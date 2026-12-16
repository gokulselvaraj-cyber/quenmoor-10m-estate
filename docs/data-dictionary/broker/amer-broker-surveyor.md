# Amer Broker Surveyor

Underwriting authority limits apply to the amer broker surveyor; amounts above the limit go to a referral queue.
Finance reconciles the amer broker surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| settlement date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Underwriting team.
