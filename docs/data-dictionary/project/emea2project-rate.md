# Emea2Project Rate

The emea2project rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2project rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
