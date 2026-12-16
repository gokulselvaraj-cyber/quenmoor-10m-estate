# Emea1Marine Deductible

The nightly batch picks up open emea1marine deductible records and carries them into the bordereau extract.
Every change to a emea1marine deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
