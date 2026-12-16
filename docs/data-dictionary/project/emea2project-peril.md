# Emea2Project Peril

Underwriting authority limits apply to the emea2project peril; amounts above the limit go to a referral queue.
The emea2project peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
