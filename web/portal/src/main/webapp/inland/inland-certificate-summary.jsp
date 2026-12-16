<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-certificate-summary: inland certificate for the monthly bordereau --%>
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
  <c:if test="${inlandCertificate.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandCertificate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandCertificate.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCertificate.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCertificate.certificateNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCertificate.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-certificate.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${inlandCertificate.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCertificate.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCertificate.certificateNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandCertificate.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandCertificate.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandCertificate.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-certificate.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCertificate.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCertificate.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-certificate.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
