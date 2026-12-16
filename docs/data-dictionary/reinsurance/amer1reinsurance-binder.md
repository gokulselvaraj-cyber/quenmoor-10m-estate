# Amer1Reinsurance Binder

The amer1reinsurance binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
