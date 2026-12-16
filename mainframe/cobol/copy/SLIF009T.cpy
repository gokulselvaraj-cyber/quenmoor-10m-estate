      * ==================================================================
      * COPYBOOK : SLIF009T - FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF009T.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(16).
           05  SLIF-VOYAGE-REF            PIC X(16).
           05  SLIF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIF-LINE-COUNT            PIC S9(9) COMP.
           05  SLIF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIF-CONTACT-EMAIL         PIC X(80).
           05  SLIF-CARGO-CLASS           PIC X(4).
           05  SLIF-EFFECTIVE-DATE        PIC 9(8).
           05  SLIF-EFFECTIVE-DATE-R REDEFINES SLIF-EFFECTIVE-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-SURVEYOR-REF          PIC X(12).
           05  SLIF-FILLER          PIC X(33).
