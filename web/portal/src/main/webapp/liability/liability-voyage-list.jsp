<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-voyage-list: liability voyage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Voyage" />
</jsp:include>
<div class="qnm-page qnm-liability-voyage">
  <h1>Liability Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Liability ref</th>
      <th>Created by</th>
      <th>Container count</th>
      <th>Line count</th>
      <th>Deductible amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityVoyage.settlementDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVoyage.voyageNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVoyage.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityVoyage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${liabilityVoyage.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-voyage.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVoyage.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityVoyage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
