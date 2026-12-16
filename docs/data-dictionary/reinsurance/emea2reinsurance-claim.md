# Emea2Reinsurance Claim

Finance reconciles the emea2reinsurance claim totals against the ledger at the end of each period.
The emea2reinsurance claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Underwriting team.
