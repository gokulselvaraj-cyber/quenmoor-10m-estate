# Amer1Transit Clause

Underwriting authority limits apply to the amer1transit clause; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1transit clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Underwriting team.
