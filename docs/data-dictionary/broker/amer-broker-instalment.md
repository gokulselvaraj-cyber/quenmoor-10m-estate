# Amer Broker Instalment

The amer broker instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| country code | code | 2 |
| cargo class | code | 4 |
| contact email | str | 80 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Finance team.
