# Emea1Transit Certificate

The nightly batch picks up open emea1transit certificate records and carries them into the bordereau extract.
The emea1transit certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
