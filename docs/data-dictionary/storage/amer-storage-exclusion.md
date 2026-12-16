# Amer Storage Exclusion

The nightly batch picks up open amer storage exclusion records and carries them into the bordereau extract.
Every change to a amer storage exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Operations team.
