# Levant2Fleet Hold

Underwriting authority limits apply to the levant2fleet hold; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Underwriting team.
