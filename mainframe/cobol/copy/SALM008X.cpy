      * ==================================================================
      * COPYBOOK : SALM008X - MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM008X.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(10).
           05  SALM-STATUS-CODE           PIC X(3).
           05  SALM-CREATED-BY            PIC X(12).
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-VOYAGE-REF            PIC X(16).
           05  SALM-TREATY-REF            PIC X(12).
           05  SALM-CONTACT-EMAIL         PIC X(80).
           05  SALM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALM-LIEN-FLAG             PIC X.
           05  SALM-PRIORITY              PIC S9(9) COMP.
           05  SALM-COUNTRY-CODE          PIC X(2).
           05  SALM-FILLER          PIC X(25).
