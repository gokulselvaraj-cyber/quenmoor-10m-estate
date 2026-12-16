# Baltic1Liability Premium

Every change to a baltic1liability premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1liability premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.
