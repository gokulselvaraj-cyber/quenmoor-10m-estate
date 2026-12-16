<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-depot-list: reinsurance depot before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Depot" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-depot">
  <h1>Reinsurance Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Reinsurance ref</th>
      <th>Lien flag</th>
      <th>Reserve amount</th>
      <th>Surveyor ref</th>
      <th>Port of discharge</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-depot.depot-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDepot.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDepot.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceDepot.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDepot.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-depot.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDepot.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-depot.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDepot.depotNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDepot.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceDepot.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(reinsuranceDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDepot.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(reinsuranceDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDepot.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDepot.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-depot.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDepot.effectiveDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDepot.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-depot.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDepot.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDepot.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDepot.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-depot.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
