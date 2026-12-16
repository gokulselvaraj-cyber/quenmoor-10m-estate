# Emea1Hull Accumulation

Underwriting authority limits apply to the emea1hull accumulation; amounts above the limit go to a referral queue.
The emea1hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
