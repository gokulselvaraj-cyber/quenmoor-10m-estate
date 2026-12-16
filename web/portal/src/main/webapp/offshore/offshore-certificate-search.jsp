<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-certificate-search: offshore certificate so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Certificate" />
</jsp:include>
<div class="qnm-page qnm-offshore-certificate">
  <h1>Offshore Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Offshore ref</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
      <th>Vessel name</th>
      <th>Created ts</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCertificate.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCertificate.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCertificate.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-certificate.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.certificateNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreCertificate.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCertificate.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreCertificate.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${offshoreCertificate.certificateNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreCertificate.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshoreCertificate.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-certificate.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-certificate.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreCertificate.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshoreCertificate.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-certificate.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCertificate.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreCertificate.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreCertificate.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-certificate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-certificate.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCertificate.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-certificate.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCertificate.offshoreRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCertificate.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-certificate.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCertificate.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCertificate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
