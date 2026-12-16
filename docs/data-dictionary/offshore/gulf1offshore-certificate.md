# Gulf1Offshore Certificate

The gulf1offshore certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Claims team.
