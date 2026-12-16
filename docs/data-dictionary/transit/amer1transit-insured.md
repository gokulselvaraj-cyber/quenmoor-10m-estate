# Amer1Transit Insured

Every change to a amer1transit insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1transit insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |

Owner: Underwriting team.
