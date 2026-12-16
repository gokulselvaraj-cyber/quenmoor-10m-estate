      * ==================================================================
      * COPYBOOK : RECB01Q8 - AMER BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB01Q8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-PRIORITY              PIC S9(9) COMP.
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-FILLER          PIC X(24).
