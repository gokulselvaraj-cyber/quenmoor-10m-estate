# Baltic1Hull Payment

The nightly batch picks up open baltic1hull payment records and carries them into the bordereau extract.
The nightly batch picks up open baltic1hull payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Reinsurance team.
