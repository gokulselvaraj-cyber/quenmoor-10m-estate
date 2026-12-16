<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-certificate-list: hull certificate ahead of the audit cut-off --%>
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
  <c:if test="${hullCertificate.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(hullCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCertificate.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCertificate.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullCertificate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullCertificate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullCertificate.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullCertificate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCertificate.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-certificate.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullCertificate.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${hullCertificate.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCertificate.certificateNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCertificate.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-certificate.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
