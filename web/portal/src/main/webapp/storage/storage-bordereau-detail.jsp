<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-bordereau-detail: storage bordereau for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Bordereau" />
</jsp:include>
<div class="qnm-page qnm-storage-bordereau">
  <h1>Storage Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Storage ref</th>
      <th>Vessel name</th>
      <th>Line count</th>
      <th>Port of discharge</th>
      <th>Voyage ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageBordereau.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageBordereau.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageBordereau.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageBordereau.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-bordereau.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageBordereau.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-bordereau.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageBordereau.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.bordereauNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storageBordereau.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${storageBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageBordereau.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageBordereau.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageBordereau.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${storageBordereau.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-bordereau.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageBordereau.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-bordereau.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageBordereau.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${storageBordereau.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-bordereau.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageBordereau.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageBordereau.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-bordereau.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageBordereau.storageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageBordereau.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageBordereau.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageBordereau.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
