# Levant Fleet Hold

Every change to a levant fleet hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| insured name | str | 60 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
