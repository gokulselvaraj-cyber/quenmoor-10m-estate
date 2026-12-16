# Emea Inland Limit

The nightly batch picks up open emea inland limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea inland limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
