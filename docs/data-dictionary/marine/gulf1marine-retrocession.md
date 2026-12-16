# Gulf1Marine Retrocession

Finance reconciles the gulf1marine retrocession totals against the ledger at the end of each period.
Every change to a gulf1marine retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| country code | code | 2 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Reinsurance team.
