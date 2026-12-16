# Iberia Cargo Port

The iberia cargo port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia cargo port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Claims team.
