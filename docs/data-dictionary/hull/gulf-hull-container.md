# Gulf Hull Container

The nightly batch picks up open gulf hull container records and carries them into the bordereau extract.
The gulf hull container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| country code | code | 2 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Reinsurance team.
