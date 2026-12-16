      * ==================================================================
      * COPYBOOK : MANL02JZ - NORDIC LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL02JZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(16).
           05  MANL-TREATY-REF            PIC X(12).
           05  MANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANL-UPDATED-TS            PIC X(26).
           05  MANL-STATUS-CODE           PIC X(3).
           05  MANL-CREATED-TS            PIC X(26).
           05  MANL-LIEN-FLAG             PIC X.
           05  MANL-VESSEL-NAME           PIC X(40).
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-FILLER          PIC X(39).
