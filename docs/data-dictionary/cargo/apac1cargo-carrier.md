# Apac1Cargo Carrier

The apac1cargo carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1cargo carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.
