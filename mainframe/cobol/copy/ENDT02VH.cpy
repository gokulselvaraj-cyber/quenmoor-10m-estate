      * ==================================================================
      * COPYBOOK : ENDT02VH - IBERIA TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT02VH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(12).
           05  ENDT-CONTACT-EMAIL         PIC X(80).
           05  ENDT-LINE-COUNT            PIC S9(9) COMP.
           05  ENDT-PORT-OF-LOADING       PIC X(5).
           05  ENDT-LIEN-FLAG             PIC X.
           05  ENDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDT-CANCELLED-FLAG        PIC X.
           05  ENDT-FILLER          PIC X(21).
