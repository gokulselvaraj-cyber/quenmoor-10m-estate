# Amer1Broker Renewal

Every change to a amer1broker renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1broker renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Operations team.
