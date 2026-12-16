# Gulf Reinsurance Cancellation

Underwriting authority limits apply to the gulf reinsurance cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf reinsurance cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Reinsurance team.
