# Emea1Broker Bordereau

The nightly batch picks up open emea1broker bordereau records and carries them into the bordereau extract.
Every change to a emea1broker bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
