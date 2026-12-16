# Gulf1Storage Carrier

The nightly batch picks up open gulf1storage carrier records and carries them into the bordereau extract.
The gulf1storage carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Finance team.
