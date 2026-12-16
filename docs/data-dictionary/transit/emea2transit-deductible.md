# Emea2Transit Deductible

Finance reconciles the emea2transit deductible totals against the ledger at the end of each period.
The nightly batch picks up open emea2transit deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Claims team.
