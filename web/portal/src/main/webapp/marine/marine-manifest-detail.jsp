<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-manifest-detail: marine manifest before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Manifest" />
</jsp:include>
<div class="qnm-page qnm-marine-manifest">
  <h1>Marine Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Marine ref</th>
      <th>Settlement date</th>
      <th>Remarks</th>
      <th>Broker ref</th>
      <th>Cargo class</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineManifest.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineManifest.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineManifest.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineManifest.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineManifest.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${marineManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineManifest.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marineManifest.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(marineManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${marineManifest.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineManifest.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(marineManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${marineManifest.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
