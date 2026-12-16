      * ==================================================================
      * COPYBOOK : QUOL00QQ - EMEA LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL00QQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-APPROVED-FLAG         PIC X.
           05  QUOL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOL-PRIORITY              PIC S9(9) COMP.
           05  QUOL-BROKER-REF            PIC X(14).
           05  QUOL-CURRENCY-CODE         PIC X(3).
           05  QUOL-SURVEYOR-REF          PIC X(12).
           05  QUOL-CANCELLED-FLAG        PIC X.
           05  QUOL-FILLER          PIC X(18).
