      * ==================================================================
      * COPYBOOK : AUDB066W - AMER1BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB066W.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-TREATY-REF            PIC X(12).
           05  AUDB-QUANTITY              PIC S9(9) COMP.
           05  AUDB-COUNTRY-CODE          PIC X(2).
           05  AUDB-CURRENCY-CODE         PIC X(3).
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-FILLER          PIC X(24).
