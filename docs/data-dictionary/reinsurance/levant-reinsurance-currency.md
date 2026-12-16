# Levant Reinsurance Currency

The levant reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
