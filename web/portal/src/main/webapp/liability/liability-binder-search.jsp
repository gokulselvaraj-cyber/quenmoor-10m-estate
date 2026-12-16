<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-binder-search: liability binder for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Binder" />
</jsp:include>
<div class="qnm-page qnm-liability-binder">
  <h1>Liability Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Liability ref</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
      <th>Cargo class</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityBinder.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityBinder.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBinder.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityBinder.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.priority.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.binderNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityBinder.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${liabilityBinder.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityBinder.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(liabilityBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityBinder.binderNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.binderNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityBinder.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityBinder.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityBinder.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-binder.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityBinder.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityBinder.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-binder.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityBinder.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityBinder.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-binder.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityBinder.liabilityRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityBinder.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(liabilityBinder.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBinder.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityBinder.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityBinder.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityBinder.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(liabilityBinder.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityBinder.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityBinder.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityBinder.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-binder.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityBinder.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-binder.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
