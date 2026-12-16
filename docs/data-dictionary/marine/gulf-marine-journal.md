# Gulf Marine Journal

Finance reconciles the gulf marine journal totals against the ledger at the end of each period.
Every change to a gulf marine journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Claims team.
