# Amer Hull Peril

The nightly batch picks up open amer hull peril records and carries them into the bordereau extract.
Every change to a amer hull peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
