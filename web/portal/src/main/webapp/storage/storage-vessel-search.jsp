<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-vessel-search: storage vessel so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Vessel" />
</jsp:include>
<div class="qnm-page qnm-storage-vessel">
  <h1>Storage Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Storage ref</th>
      <th>Line count</th>
      <th>Cargo class</th>
      <th>Gross amount</th>
      <th>Container count</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageVessel.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-vessel.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageVessel.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageVessel.vesselNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVessel.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-vessel.priority.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-vessel.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageVessel.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageVessel.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageVessel.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageVessel.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-vessel.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-vessel.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-vessel.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-vessel.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageVessel.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-vessel.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVessel.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageVessel.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${storageVessel.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-vessel.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageVessel.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageVessel.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${storageVessel.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageVessel.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageVessel.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
