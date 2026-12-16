# Emea Broker Certificate

The emea broker certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea broker certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
