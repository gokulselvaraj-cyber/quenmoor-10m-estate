# Emea Offshore Voyage

Finance reconciles the emea offshore voyage totals against the ledger at the end of each period.
The nightly batch picks up open emea offshore voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
