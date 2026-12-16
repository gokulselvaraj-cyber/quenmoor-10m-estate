# Levant Liability Port

Every change to a levant liability port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant liability port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| created by | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
