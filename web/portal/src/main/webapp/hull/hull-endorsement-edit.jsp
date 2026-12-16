<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-endorsement-edit: hull endorsement for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Endorsement" />
</jsp:include>
<div class="qnm-page qnm-hull-endorsement">
  <h1>Hull Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Hull ref</th>
      <th>Insured name</th>
      <th>Deductible amount</th>
      <th>Quantity</th>
      <th>Status code</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullEndorsement.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${hullEndorsement.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-endorsement.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullEndorsement.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullEndorsement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullEndorsement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullEndorsement.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullEndorsement.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullEndorsement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullEndorsement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${hullEndorsement.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-endorsement.hull-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
