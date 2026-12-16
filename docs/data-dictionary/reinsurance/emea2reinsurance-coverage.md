# Emea2Reinsurance Coverage

Finance reconciles the emea2reinsurance coverage totals against the ledger at the end of each period.
The nightly batch picks up open emea2reinsurance coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Finance team.
