# Emea1Liability Inspection

The nightly batch picks up open emea1liability inspection records and carries them into the bordereau extract.
Every change to a emea1liability inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |

Owner: Underwriting team.
