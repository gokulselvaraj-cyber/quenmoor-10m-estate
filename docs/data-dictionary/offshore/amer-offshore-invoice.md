# Amer Offshore Invoice

Finance reconciles the amer offshore invoice totals against the ledger at the end of each period.
Every change to a amer offshore invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
