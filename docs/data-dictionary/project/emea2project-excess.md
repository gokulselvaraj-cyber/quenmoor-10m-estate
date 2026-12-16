# Emea2Project Excess

Underwriting authority limits apply to the emea2project excess; amounts above the limit go to a referral queue.
The emea2project excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
