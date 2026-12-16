# Apac Inland Certificate

Finance reconciles the apac inland certificate totals against the ledger at the end of each period.
Every change to a apac inland certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
