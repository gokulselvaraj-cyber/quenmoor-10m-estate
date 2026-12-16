# Emea2Transit Incident

The nightly batch picks up open emea2transit incident records and carries them into the bordereau extract.
Finance reconciles the emea2transit incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
