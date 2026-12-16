# Baltic1Broker Adjuster

Every change to a baltic1broker adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1broker adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Claims team.
