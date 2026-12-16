# Levant2Offshore Invoice

Every change to a levant2offshore invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Claims team.
