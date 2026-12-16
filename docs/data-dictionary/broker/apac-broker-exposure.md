# Apac Broker Exposure

The nightly batch picks up open apac broker exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac broker exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Underwriting team.
