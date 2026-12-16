# Amer Inland Certificate

The amer inland certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer inland certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
