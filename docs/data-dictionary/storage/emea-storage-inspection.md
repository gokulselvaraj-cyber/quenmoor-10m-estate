# Emea Storage Inspection

The nightly batch picks up open emea storage inspection records and carries them into the bordereau extract.
The emea storage inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
