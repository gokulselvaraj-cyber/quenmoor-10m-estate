<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-binder-edit: hull binder for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Binder" />
</jsp:include>
<div class="qnm-page qnm-hull-binder">
  <h1>Hull Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Hull ref</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(hullBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${hullBinder.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-binder.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-binder.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-binder.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-binder.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullBinder.binderNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBinder.hullRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBinder.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(hullBinder.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullBinder.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBinder.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullBinder.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullBinder.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
