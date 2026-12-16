# Levant Reinsurance Excess

The nightly batch picks up open levant reinsurance excess records and carries them into the bordereau extract.
The levant reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Operations team.
