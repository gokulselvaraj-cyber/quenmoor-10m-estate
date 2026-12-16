# Emea1Cargo Payment

Underwriting authority limits apply to the emea1cargo payment; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Underwriting team.
