# Emea2Reinsurance Bordereau

The nightly batch picks up open emea2reinsurance bordereau records and carries them into the bordereau extract.
Every change to a emea2reinsurance bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Operations team.
