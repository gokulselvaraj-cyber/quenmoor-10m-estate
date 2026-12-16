<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-voyage-edit: hull voyage for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Voyage" />
</jsp:include>
<div class="qnm-page qnm-hull-voyage">
  <h1>Hull Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Hull ref</th>
      <th>Sum insured</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Expiry date</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullVoyage.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVoyage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVoyage.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(hullVoyage.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${hullVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullVoyage.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullVoyage.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-voyage.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullVoyage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${hullVoyage.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-voyage.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVoyage.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVoyage.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullVoyage.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
