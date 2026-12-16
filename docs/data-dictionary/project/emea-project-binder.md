# Emea Project Binder

The nightly batch picks up open emea project binder records and carries them into the bordereau extract.
Every change to a emea project binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
