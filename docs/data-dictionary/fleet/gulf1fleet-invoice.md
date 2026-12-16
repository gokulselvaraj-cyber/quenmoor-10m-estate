# Gulf1Fleet Invoice

Every change to a gulf1fleet invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1fleet invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Claims team.
