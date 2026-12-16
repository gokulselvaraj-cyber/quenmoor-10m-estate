# Baltic Liability Route

Underwriting authority limits apply to the baltic liability route; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic liability route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Operations team.
