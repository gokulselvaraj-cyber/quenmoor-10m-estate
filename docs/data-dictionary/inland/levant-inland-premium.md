# Levant Inland Premium

The levant inland premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant inland premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.
