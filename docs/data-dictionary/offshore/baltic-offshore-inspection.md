# Baltic Offshore Inspection

The nightly batch picks up open baltic offshore inspection records and carries them into the bordereau extract.
Every change to a baltic offshore inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
