# Emea1Inland Port

The nightly batch picks up open emea1inland port records and carries them into the bordereau extract.
The emea1inland port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Reinsurance team.
