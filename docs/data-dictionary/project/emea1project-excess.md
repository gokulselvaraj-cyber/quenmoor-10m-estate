# Emea1Project Excess

Underwriting authority limits apply to the emea1project excess; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Finance team.
