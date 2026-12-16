<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-manifest-summary: marine manifest so finance can reconcile --%>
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
  <c:choose>
    <c:when test="${marineManifest.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineManifest.manifestNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineManifest.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(marineManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${marineManifest.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineManifest.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${marineManifest.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineManifest.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineManifest.manifestNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineManifest.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${marineManifest.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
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
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineManifest.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marineManifest.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.marineRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineManifest.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineManifest.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineManifest.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineManifest.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineManifest.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-manifest.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineManifest.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineManifest.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
