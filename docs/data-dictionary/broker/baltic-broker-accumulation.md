# Baltic Broker Accumulation

Underwriting authority limits apply to the baltic broker accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Operations team.
