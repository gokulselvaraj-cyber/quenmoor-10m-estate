<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-condition-list: emea marine condition when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Condition" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-condition">
  <h1>Emea Marine Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Marine ref</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Gross weight kg</th>
      <th>Cancelled flag</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaMarineCondition.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCondition.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineCondition.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCondition.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCondition.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaMarineCondition.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(emeaMarineCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaMarineCondition.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaMarineCondition.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaMarineCondition.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-condition.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineCondition.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCondition.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
