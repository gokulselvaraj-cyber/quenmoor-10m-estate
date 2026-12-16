# Levant Broker Statement

The nightly batch picks up open levant broker statement records and carries them into the bordereau extract.
Every change to a levant broker statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
