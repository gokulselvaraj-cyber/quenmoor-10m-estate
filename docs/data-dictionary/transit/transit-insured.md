# Transit Insured

The nightly batch picks up open transit insured records and carries them into the bordereau extract.
The transit insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| settlement date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Operations team.
