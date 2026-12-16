<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-salvage-list: fleet salvage for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Salvage" />
</jsp:include>
<div class="qnm-page qnm-fleet-salvage">
  <h1>Fleet Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Fleet ref</th>
      <th>Status code</th>
      <th>Insured name</th>
      <th>Port of discharge</th>
      <th>Lien flag</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetSalvage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetSalvage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetSalvage.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetSalvage.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetSalvage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetSalvage.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetSalvage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetSalvage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetSalvage.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetSalvage.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetSalvage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetSalvage.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetSalvage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${fleetSalvage.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-salvage.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetSalvage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${fleetSalvage.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-salvage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSalvage.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSalvage.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSalvage.perilCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSalvage.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
