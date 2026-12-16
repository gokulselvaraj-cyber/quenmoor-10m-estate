# Apac Liability Carrier

Every change to a apac liability carrier is written to the audit table with the user id and a timestamp.
The apac liability carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
