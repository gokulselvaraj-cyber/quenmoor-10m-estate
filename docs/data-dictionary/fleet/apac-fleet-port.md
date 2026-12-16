# Apac Fleet Port

The nightly batch picks up open apac fleet port records and carries them into the bordereau extract.
Every change to a apac fleet port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Claims team.
