# Nordic Liability Reserve

The nightly batch picks up open nordic liability reserve records and carries them into the bordereau extract.
The nordic liability reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
