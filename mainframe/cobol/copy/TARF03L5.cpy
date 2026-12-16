      * ==================================================================
      * COPYBOOK : TARF03L5 - GULF FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF03L5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(16).
           05  TARF-SURVEYOR-REF          PIC X(12).
           05  TARF-LIEN-FLAG             PIC X.
           05  TARF-CONTACT-EMAIL         PIC X(80).
           05  TARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARF-CREATED-BY            PIC X(12).
           05  TARF-VESSEL-NAME           PIC X(40).
           05  TARF-QUANTITY              PIC S9(9) COMP.
           05  TARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-VOYAGE-REF            PIC X(16).
           05  TARF-FILLER          PIC X(33).
