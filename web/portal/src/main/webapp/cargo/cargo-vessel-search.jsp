<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-vessel-search: cargo vessel for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Vessel" />
</jsp:include>
<div class="qnm-page qnm-cargo-vessel">
  <h1>Cargo Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Cargo ref</th>
      <th>Peril code</th>
      <th>Net amount</th>
      <th>Created ts</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoVessel.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${cargoVessel.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-vessel.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVessel.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(cargoVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoVessel.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVessel.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoVessel.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVessel.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
