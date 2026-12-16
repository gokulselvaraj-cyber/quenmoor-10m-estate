<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-depot-search: cargo depot so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Depot" />
</jsp:include>
<div class="qnm-page qnm-cargo-depot">
  <h1>Cargo Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Cargo ref</th>
      <th>Port of loading</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
      <th>Contact email</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoDepot.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoDepot.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-depot.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoDepot.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${cargoDepot.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-depot.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoDepot.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoDepot.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoDepot.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${cargoDepot.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-depot.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoDepot.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoDepot.depotNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoDepot.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoDepot.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoDepot.depotNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoDepot.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoDepot.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoDepot.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoDepot.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoDepot.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-depot.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoDepot.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoDepot.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-depot.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-depot.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoDepot.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoDepot.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoDepot.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoDepot.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoDepot.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-depot.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoDepot.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-depot.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoDepot.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoDepot.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoDepot.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-depot.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
