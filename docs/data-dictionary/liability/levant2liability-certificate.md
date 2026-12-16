# Levant2Liability Certificate

The levant2liability certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2liability certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
