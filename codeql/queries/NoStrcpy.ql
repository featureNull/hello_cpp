/**
 * @name Call to strcpy
 * @description Finds all calls to strcpy, which does no bounds checking.
 * @kind problem
 * @problem.severity warning
 * @id hello-cpp/no-strcpy
 * @tags security
 *       external/cwe/cwe-120
 */

// Run locally (after creating a database, see README):
//   cd codeql && codeql pack install
//   codeql database analyze ../codeql-db queries/NoStrcpy.ql --format=sarif-latest --output=nostrcpy.sarif

import cpp

from FunctionCall call
where call.getTarget().hasGlobalOrStdName("strcpy")
select call, "Call to strcpy: use a bounded alternative."
