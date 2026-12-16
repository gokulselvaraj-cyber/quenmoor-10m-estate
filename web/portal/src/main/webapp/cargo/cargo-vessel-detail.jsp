<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-vessel-detail: cargo vessel for the nightly close --%>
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
  <c:choose>
    <c:when test="${cargoVessel.vesselName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVessel.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVessel.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVessel.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVessel.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVessel.portOfLoading == 'A'}">
      <span class="badge badge-ok">New</span>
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
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoVessel.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${cargoVessel.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoVessel.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVessel.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${cargoVessel.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVessel.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVessel.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVessel.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVessel.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVessel.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVessel.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVessel.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoVessel.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoVessel.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVessel.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
