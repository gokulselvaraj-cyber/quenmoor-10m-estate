# Amer1Transit Referral

Finance reconciles the amer1transit referral totals against the ledger at the end of each period.
The nightly batch picks up open amer1transit referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
