# Iberia Storage Referral

Underwriting authority limits apply to the iberia storage referral; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Reinsurance team.
