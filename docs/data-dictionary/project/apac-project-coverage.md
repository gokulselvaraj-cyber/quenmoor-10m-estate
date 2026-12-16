# Apac Project Coverage

Every change to a apac project coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the apac project coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Operations team.
