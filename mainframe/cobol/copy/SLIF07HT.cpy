      * ==================================================================
      * COPYBOOK : SLIF07HT - IBERIA1FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF07HT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(12).
           05  SLIF-UPDATED-TS            PIC X(26).
           05  SLIF-EFFECTIVE-DATE        PIC 9(8).
           05  SLIF-EFFECTIVE-DATE-R REDEFINES SLIF-EFFECTIVE-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-SURVEYOR-REF          PIC X(12).
           05  SLIF-TREATY-REF            PIC X(12).
           05  SLIF-CANCELLED-FLAG        PIC X.
           05  SLIF-APPROVED-FLAG         PIC X.
           05  SLIF-CREATED-TS            PIC X(26).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-FILLER          PIC X(33).
