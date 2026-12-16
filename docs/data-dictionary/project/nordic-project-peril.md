# Nordic Project Peril

Underwriting authority limits apply to the nordic project peril; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic project peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Underwriting team.
