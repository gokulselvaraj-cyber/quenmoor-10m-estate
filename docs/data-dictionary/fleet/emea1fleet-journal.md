# Emea1Fleet Journal

Finance reconciles the emea1fleet journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1fleet journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| expiry date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| lien flag | bool | 1 |
| priority | int | 3 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Claims team.
