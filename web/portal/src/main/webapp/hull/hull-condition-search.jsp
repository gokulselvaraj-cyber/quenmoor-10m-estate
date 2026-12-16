<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-condition-search: hull condition for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Condition" />
</jsp:include>
<div class="qnm-page qnm-hull-condition">
  <h1>Hull Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Hull ref</th>
      <th>Line count</th>
      <th>Status code</th>
      <th>Gross amount</th>
      <th>Treaty ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullCondition.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullCondition.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCondition.conditionNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-condition.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCondition.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullCondition.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullCondition.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-condition.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCondition.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCondition.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCondition.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCondition.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCondition.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${hullCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullCondition.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-condition.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCondition.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCondition.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-condition.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCondition.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullCondition.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullCondition.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-condition.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCondition.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCondition.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCondition.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
