# Amer1Offshore Premium

The nightly batch picks up open amer1offshore premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| line count | int | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Claims team.
