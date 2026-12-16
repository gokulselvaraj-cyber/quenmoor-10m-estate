# Gulf Broker Recovery

The nightly batch picks up open gulf broker recovery records and carries them into the bordereau extract.
The gulf broker recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
