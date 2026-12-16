<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-settlement-edit: liability settlement for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Settlement" />
</jsp:include>
<div class="qnm-page qnm-liability-settlement">
  <h1>Liability Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Liability ref</th>
      <th>Currency code</th>
      <th>Approved flag</th>
      <th>Priority</th>
      <th>Port of loading</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilitySettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilitySettlement.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySettlement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySettlement.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySettlement.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySettlement.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySettlement.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySettlement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-settlement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySettlement.settlementNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySettlement.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySettlement.settlementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySettlement.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySettlement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
