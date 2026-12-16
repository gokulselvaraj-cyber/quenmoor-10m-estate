# Emea2Storage Peril

The emea2storage peril is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2storage peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
