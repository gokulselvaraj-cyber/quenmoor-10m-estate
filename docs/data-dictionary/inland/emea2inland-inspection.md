# Emea2Inland Inspection

Every change to a emea2inland inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2inland inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
