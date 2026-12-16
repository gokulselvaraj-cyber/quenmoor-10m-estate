# Emea2Storage Instalment

The emea2storage instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2storage instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Finance team.
