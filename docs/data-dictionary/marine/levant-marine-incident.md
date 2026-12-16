# Levant Marine Incident

Finance reconciles the levant marine incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant marine incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| country code | code | 2 |
| priority | int | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
