# Gulf1Transit Certificate

The nightly batch picks up open gulf1transit certificate records and carries them into the bordereau extract.
The gulf1transit certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| created by | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| status code | code | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
