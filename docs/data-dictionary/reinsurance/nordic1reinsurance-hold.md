# Nordic1Reinsurance Hold

Every change to a nordic1reinsurance hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1reinsurance hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Underwriting team.
