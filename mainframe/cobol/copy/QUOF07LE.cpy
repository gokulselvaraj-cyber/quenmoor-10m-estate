      * ==================================================================
      * COPYBOOK : QUOF07LE - IBERIA1FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF07LE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOF-VOYAGE-REF            PIC X(16).
           05  QUOF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOF-VESSEL-NAME           PIC X(40).
           05  QUOF-SURVEYOR-REF          PIC X(12).
           05  QUOF-PRIORITY              PIC S9(9) COMP.
           05  QUOF-CREATED-TS            PIC X(26).
           05  QUOF-FILLER          PIC X(18).
