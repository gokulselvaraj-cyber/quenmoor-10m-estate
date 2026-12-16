<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-certificate-search: inland certificate after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Certificate" />
</jsp:include>
<div class="qnm-page qnm-inland-certificate">
  <h1>Inland Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Inland ref</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Port of discharge</th>
      <th>Created ts</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandCertificate.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandCertificate.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${inlandCertificate.certificateNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCertificate.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCertificate.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCertificate.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${inlandCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCertificate.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandCertificate.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCertificate.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCertificate.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCertificate.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandCertificate.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${inlandCertificate.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandCertificate.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${inlandCertificate.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
