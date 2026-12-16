# Baltic Inland Excess

Underwriting authority limits apply to the baltic inland excess; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic inland excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Claims team.
