<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-depot-detail: fleet depot when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Depot" />
</jsp:include>
<div class="qnm-page qnm-fleet-depot">
  <h1>Fleet Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Fleet ref</th>
      <th>Insured name</th>
      <th>Tax amount</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetDepot.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-depot.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetDepot.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetDepot.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetDepot.depotNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetDepot.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-depot.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetDepot.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-depot.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(fleetDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetDepot.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetDepot.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetDepot.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetDepot.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetDepot.fleetRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetDepot.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-depot.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetDepot.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-depot.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${fleetDepot.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-depot.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetDepot.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-depot.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetDepot.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetDepot.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-depot.depot-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetDepot.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetDepot.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetDepot.fleetRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetDepot.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetDepot.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(fleetDepot.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
