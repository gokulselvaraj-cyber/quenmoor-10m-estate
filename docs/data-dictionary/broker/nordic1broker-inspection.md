# Nordic1Broker Inspection

Underwriting authority limits apply to the nordic1broker inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Claims team.
