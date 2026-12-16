# Gulf Transit Exposure

Every change to a gulf transit exposure is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 10 |
| sum insured | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
