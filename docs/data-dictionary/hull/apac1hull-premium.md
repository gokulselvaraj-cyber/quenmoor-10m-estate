# Apac1Hull Premium

The apac1hull premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
