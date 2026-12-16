# Levant Inland Hold

The levant inland hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant inland hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |
| effective date | date | 8 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Claims team.
