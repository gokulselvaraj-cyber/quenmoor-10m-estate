# Apac1Marine Recovery

The nightly batch picks up open apac1marine recovery records and carries them into the bordereau extract.
Finance reconciles the apac1marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
