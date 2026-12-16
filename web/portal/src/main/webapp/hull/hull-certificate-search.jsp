<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-certificate-search: hull certificate so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Certificate" />
</jsp:include>
<div class="qnm-page qnm-hull-certificate">
  <h1>Hull Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Hull ref</th>
      <th>Container count</th>
      <th>Expiry date</th>
      <th>Reserve amount</th>
      <th>Priority</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullCertificate.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.certificateNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCertificate.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullCertificate.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.hullRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.certificateNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.hullRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(hullCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <c:if test="${hullCertificate.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullCertificate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCertificate.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCertificate.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullCertificate.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullCertificate.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCertificate.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
