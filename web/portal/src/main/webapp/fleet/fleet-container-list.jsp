<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-container-list: fleet container before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Container" />
</jsp:include>
<div class="qnm-page qnm-fleet-container">
  <h1>Fleet Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Fleet ref</th>
      <th>Container count</th>
      <th>Vessel name</th>
      <th>Currency code</th>
      <th>Port of loading</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetContainer.fleetRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetContainer.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-container.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetContainer.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetContainer.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetContainer.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetContainer.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-container.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetContainer.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(fleetContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(fleetContainer.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetContainer.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetContainer.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetContainer.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetContainer.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetContainer.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetContainer.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${fleetContainer.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetContainer.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetContainer.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-container.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-container.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetContainer.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${fleetContainer.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetContainer.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetContainer.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.containerNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetContainer.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetContainer.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetContainer.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetContainer.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-container.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetContainer.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetContainer.perilCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
