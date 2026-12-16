<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-certificate-summary: fleet certificate for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Certificate" />
</jsp:include>
<div class="qnm-page qnm-fleet-certificate">
  <h1>Fleet Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Fleet ref</th>
      <th>Country code</th>
      <th>Port of loading</th>
      <th>Gross amount</th>
      <th>Updated ts</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetCertificate.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCertificate.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetCertificate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCertificate.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCertificate.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCertificate.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCertificate.certificateNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCertificate.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-certificate.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(fleetCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <c:if test="${fleetCertificate.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-certificate.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCertificate.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-certificate.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCertificate.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCertificate.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetCertificate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetCertificate.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${fleetCertificate.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-certificate.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCertificate.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-certificate.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
